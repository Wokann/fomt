    @ M4A commands used by the song sequences.
    .equ W01,   0x81
    .equ W02,   0x82
    .equ W03,   0x83
    .equ W04,   0x84
    .equ W05,   0x85
    .equ W06,   0x86
    .equ W07,   0x87
    .equ W08,   0x88
    .equ W09,   0x89
    .equ W10,   0x8A
    .equ W11,   0x8B
    .equ W12,   0x8C
    .equ W13,   0x8D
    .equ W14,   0x8E
    .equ W15,   0x8F
    .equ W16,   0x90
    .equ W17,   0x91
    .equ W18,   0x92
    .equ W19,   0x93
    .equ W20,   0x94
    .equ W21,   0x95
    .equ W22,   0x96
    .equ W23,   0x97
    .equ W24,   0x98
    .equ W28,   0x99
    .equ W30,   0x9A
    .equ W32,   0x9B
    .equ W36,   0x9C
    .equ W40,   0x9D
    .equ W42,   0x9E
    .equ W44,   0x9F
    .equ W48,   0xA0
    .equ W52,   0xA1
    .equ W54,   0xA2
    .equ W56,   0xA3
    .equ W60,   0xA4
    .equ W64,   0xA5
    .equ W66,   0xA6
    .equ W68,   0xA7
    .equ W72,   0xA8
    .equ W76,   0xA9
    .equ W78,   0xAA
    .equ W80,   0xAB
    .equ W84,   0xAC
    .equ W88,   0xAD
    .equ W90,   0xAE
    .equ W92,   0xAF
    .equ W96,   0xB0
    .equ FINE,  0xB1
    .equ GOTO,  0xB2
    .equ PATT,  0xB3
    .equ PEND,  0xB4
    .equ TEMPO, 0xBB
    .equ KEYSH, 0xBC
    .equ VOICE, 0xBD
    .equ VOL,   0xBE
    .equ PAN,   0xBF
    .equ BEND,  0xC0
    .equ EOT,   0xCE
    .equ TIE,   0xCF
    .equ N01,   0xD0
    .equ N02,   0xD1
    .equ N03,   0xD2
    .equ N04,   0xD3
    .equ N05,   0xD4
    .equ N06,   0xD5
    .equ N07,   0xD6
    .equ N08,   0xD7
    .equ N09,   0xD8
    .equ N10,   0xD9
    .equ N11,   0xDA
    .equ N12,   0xDB
    .equ N13,   0xDC
    .equ N14,   0xDD
    .equ N15,   0xDE
    .equ N16,   0xDF
    .equ N17,   0xE0
    .equ N18,   0xE1
    .equ N19,   0xE2
    .equ N20,   0xE3
    .equ N21,   0xE4
    .equ N22,   0xE5
    .equ N23,   0xE6
    .equ N24,   0xE7
    .equ N28,   0xE8
    .equ N30,   0xE9
    .equ N32,   0xEA
    .equ N36,   0xEB
    .equ N40,   0xEC
    .equ N42,   0xED
    .equ N44,   0xEE
    .equ N48,   0xEF
    .equ N52,   0xF0
    .equ N54,   0xF1
    .equ N56,   0xF2
    .equ N60,   0xF3
    .equ N64,   0xF4
    .equ N66,   0xF5
    .equ N68,   0xF6
    .equ N72,   0xF7
    .equ N78,   0xF9
    .equ N80,   0xFA
    .equ N84,   0xFB
    .equ N88,   0xFC
    .equ N90,   0xFD
    .equ N92,   0xFE
    .equ N96,   0xFF

    @ Keep the sequences in original ROM order.
    .include "data/sound/songs/bgm_spring.inc"
    .include "data/sound/songs/bgm_summer.inc"
    .include "data/sound/songs/bgm_autumn.inc"
    .include "data/sound/songs/bgm_winter.inc"
    .include "data/sound/songs/bgm_sadness.inc"
    .include "data/sound/songs/bgm_wedding.inc"
    .include "data/sound/songs/bgm_festival.inc"
    .include "data/sound/songs/bgm_music_festival.inc"
    .include "data/sound/songs/bgm_animal_festival.inc"
    .include "data/sound/songs/ambience_rain.inc"
    .include "data/sound/songs/ambience_storm.inc"
    .include "data/sound/songs/ambience_beach.inc"
    .include "data/sound/songs/bgm_mineral_town.inc"
    .include "data/sound/songs/ambience_night.inc"
    .include "data/sound/songs/bgm_music_festival_performance.inc"
    .include "data/sound/songs/bgm_rival_event.inc"
    .include "data/sound/songs/bgm_love_event.inc"
    .include "data/sound/songs/record_spring_song.inc"
    .include "data/sound/songs/record_town_spirit.inc"
    .include "data/sound/songs/record_flower_bud_fall.inc"
    .include "data/sound/songs/record_64_memories.inc"
    .include "data/sound/songs/record_marine_jazz.inc"
    .include "data/sound/songs/record_butterfly.inc"
    .include "data/sound/songs/record_summer_memories.inc"
    .include "data/sound/songs/record_autumn_joy.inc"
    .include "data/sound/songs/record_quiet_winter.inc"
    .include "data/sound/songs/record_griffin_blue.inc"
    .include "data/sound/songs/record_album_11.inc"
    .include "data/sound/songs/record_album_12.inc"
    .include "data/sound/songs/record_album_13.inc"
    .include "data/sound/songs/record_album_14.inc"
    .include "data/sound/songs/record_album_15.inc"
    .include "data/sound/songs/bgm_festival_horse_race_minigame.inc"
    .include "data/sound/songs/bgm_harvest_sprite_minigame.inc"
    .include "data/sound/songs/bgm_title_screen.inc"
    .include "data/sound/songs/bgm_credits.inc"
    .include "data/sound/songs/bgm_childhood.inc"
    .include "data/sound/songs/sfx_eat.inc"
    .include "data/sound/songs/sfx_drink.inc"
    .include "data/sound/songs/audio_103.inc"
    .include "data/sound/songs/audio_104.inc"
    .include "data/sound/songs/sfx_enter_hot_spring.inc"
    .include "data/sound/songs/sfx_pick_up_item.inc"
    .include "data/sound/songs/sfx_rucksack_item_transfer.inc"
    .include "data/sound/songs/sfx_throw_item.inc"
    .include "data/sound/songs/sfx_thrown_item_lands.inc"
    .include "data/sound/songs/sfx_shipment_deposit.inc"
    .include "data/sound/songs/sfx_sickle_cut.inc"
    .include "data/sound/songs/sfx_sickle_variant_1.inc"
    .include "data/sound/songs/sfx_sickle_variant_2.inc"
    .include "data/sound/songs/sfx_sickle_variant_3.inc"
    .include "data/sound/songs/sfx_sickle_variant_4.inc"
    .include "data/sound/songs/sfx_sickle_variant_5.inc"
    .include "data/sound/songs/sfx_sickle_variant_6.inc"
    .include "data/sound/songs/sfx_hoe_till.inc"
    .include "data/sound/songs/audio_119.inc"
    .include "data/sound/songs/audio_120.inc"
    .include "data/sound/songs/sfx_light_fireplace.inc"
    .include "data/sound/songs/audio_122.inc"
    .include "data/sound/songs/audio_123.inc"
    .include "data/sound/songs/sfx_add_item_to_fire.inc"
    .include "data/sound/songs/sfx_hammer_small_stone.inc"
    .include "data/sound/songs/sfx_hammer_large_stone.inc"
    .include "data/sound/songs/sfx_hammer_huge_stone.inc"
    .include "data/sound/songs/sfx_hammer_variant_1.inc"
    .include "data/sound/songs/sfx_hammer_variant_2.inc"
    .include "data/sound/songs/sfx_hammer_variant_3.inc"
    .include "data/sound/songs/sfx_hammer_max_charged_swing.inc"
    .include "data/sound/songs/sfx_axe_branch_chop.inc"
    .include "data/sound/songs/sfx_axe_stump_chop.inc"
    .include "data/sound/songs/sfx_axe_variant_1.inc"
    .include "data/sound/songs/sfx_axe_variant_2.inc"
    .include "data/sound/songs/sfx_axe_variant_3.inc"
    .include "data/sound/songs/sfx_axe_variant_4.inc"
    .include "data/sound/songs/sfx_axe_max_charged_swing.inc"
    .include "data/sound/songs/sfx_watering_can_pour.inc"
    .include "data/sound/songs/sfx_watering_can_pour_variant_1.inc"
    .include "data/sound/songs/sfx_watering_can_pour_variant_2.inc"
    .include "data/sound/songs/sfx_watering_can_pour_variant_3.inc"
    .include "data/sound/songs/sfx_watering_can_pour_variant_4.inc"
    .include "data/sound/songs/sfx_watering_can_pour_variant_5.inc"
    .include "data/sound/songs/sfx_watering_can_max_charged_pour.inc"
    .include "data/sound/songs/sfx_water_splash.inc"
    .include "data/sound/songs/sfx_brush_livestock.inc"
    .include "data/sound/songs/sfx_sow_seeds.inc"
    .include "data/sound/songs/sfx_doctor_examination.inc"
    .include "data/sound/songs/audio_150.inc"
    .include "data/sound/songs/audio_151.inc"
    .include "data/sound/songs/audio_152.inc"
    .include "data/sound/songs/audio_153.inc"
    .include "data/sound/songs/audio_154.inc"
    .include "data/sound/songs/audio_155.inc"
    .include "data/sound/songs/sfx_open_door.inc"
    .include "data/sound/songs/sfx_heal_or_purify.inc"
    .include "data/sound/songs/audio_158.inc"
    .include "data/sound/songs/sfx_milk_cow.inc"
    .include "data/sound/songs/sfx_shear_sheep.inc"
    .include "data/sound/songs/sfx_cow_moo.inc"
    .include "data/sound/songs/audio_162.inc"
    .include "data/sound/songs/sfx_sheep_bleat.inc"
    .include "data/sound/songs/audio_164.inc"
    .include "data/sound/songs/audio_165.inc"
    .include "data/sound/songs/audio_166.inc"
    .include "data/sound/songs/sfx_foal_neigh.inc"
    .include "data/sound/songs/sfx_horse_neigh.inc"
    .include "data/sound/songs/sfx_dog_bark.inc"
    .include "data/sound/songs/sfx_menu_cancel_duplicate.inc"
    .include "data/sound/songs/audio_171.inc"
    .include "data/sound/songs/sfx_baby_cry.inc"
    .include "data/sound/songs/sfx_harvest_sprite_fusion_finish.inc"
    .include "data/sound/songs/sfx_harvest_sprite_fusion_pulse.inc"
    .include "data/sound/songs/sfx_time_passes.inc"
    .include "data/sound/songs/sfx_success.inc"
    .include "data/sound/songs/sfx_firework_launch.inc"
    .include "data/sound/songs/sfx_firework_explosion.inc"
    .include "data/sound/songs/sfx_ceremonial_chime.inc"
    .include "data/sound/songs/audio_180.inc"
    .include "data/sound/songs/sfx_victory.inc"
    .include "data/sound/songs/sfx_item_obtained.inc"
    .include "data/sound/songs/audio_183.inc"
    .include "data/sound/songs/sfx_attention_chime.inc"
    .include "data/sound/songs/audio_185.inc"
    .include "data/sound/songs/audio_186.inc"
    .include "data/sound/songs/sfx_minigame_time_up.inc"
    .include "data/sound/songs/sfx_star_sparkle.inc"
    .include "data/sound/songs/audio_189.inc"
    .include "data/sound/songs/sfx_harvest_goddess_appears.inc"
    .include "data/sound/songs/audio_191.inc"
    .include "data/sound/songs/sfx_question_emote.inc"
    .include "data/sound/songs/sfx_applause.inc"
    .include "data/sound/songs/sfx_menu_confirm.inc"
    .include "data/sound/songs/sfx_menu_cancel.inc"
    .include "data/sound/songs/sfx_incorrect_answer.inc"
    .include "data/sound/songs/sfx_kappa_surprise.inc"
    .include "data/sound/songs/audio_201.inc"
    .include "data/sound/songs/audio_202.inc"
    .include "data/sound/songs/sfx_menu_cursor.inc"
    .include "data/sound/songs/sfx_chicken_cluck.inc"
    .include "data/sound/songs/sfx_close_door.inc"
    .include "data/sound/songs/audio_206.inc"
    .include "data/sound/songs/audio_207.inc"
    .include "data/sound/songs/audio_208.inc"
    .include "data/sound/songs/audio_209.inc"
    .include "data/sound/songs/audio_210.inc"
