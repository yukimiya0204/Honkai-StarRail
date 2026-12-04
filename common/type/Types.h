#pragma once

#include <stdint.h>
#include <stdbool.h>
#includ//@class : RandomGen :
//
//@class : detail
// @@
//
//@class public

e <random>


typedef int Unit_ID;
typedef int32_t HP;
typedef int32_t DmgValue;
typedef float       Rate;               //割合
typedef float       AVValue;            //行動値
#define MAX_PARTY_SIZE 4
#define MAX_ENEMY_SIZE 5    
#define MAX_RELIC_SLOTS 6
#define MAX_CHARACTER_LEVEL 80
#define MAX_AUTO_TURNS 5000

#define DEFAULT_RANDOM_SEED std::random_device rd; std::mt19937 gen(rd());

#define BASE_AV 10000.0f
#define MAX_SKILL_POINTS 5

#define DEF_REDUCTION_BASE 20.0f
#define ENEMY_ID_BASE   100
#define lightcone_ID_BASE    200

#define DEBUFF_BLEED_NOMAL_DAMAGE 0.16f 
#define DEBUFF_BLEED_ELITE_DAMAGE 0.07f
#define DEBUFF_BURN_BASE 1.0f
#define DEBUFF_FROZEN_BASE 1.0f
#define DEBUFF_SHOCK_BASE 2.0f
#define DEBUFF_WINDSHEAR_BASE 1.0f
#define DEBUFF_WINDSHEAR_MAX_STACK 5
#define DEBUFF_ENTANGLEMENT_MAX_STACK 5
#define DEBUFF_ENTANGLEMENT_BASE 0.6f
#define DEBUFF_ENTANGLEMENT_MAX_STACK 5

#define TOUGHNESS_MULTIPLIER_BASE 0.50f
#define TOUGHNESS_DENOMINATOR 40.0f

//random rate(int / float) generator

//@class : RandomGen :
//
//@class : detail
// @@
//
//@class public
// @func : getEngine
// @func : gen
// @func : rd
// @func : getRandomFloat
// @func : dist
// @func : getRandomInt

class RandomGen
{
public:
    static std::mt19937& getEngine()
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        return gen;
    }

    static float getRandomFloat()
    {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        return dist(getEngine());
    }

    static int getRandomInt(int min, int max)
    {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(getEngine());
    }


};

//win judge 
typedef enum{
    BATTLE_ONGOING,
    BATTLE_WIN,
    BATTLE_LOSE
}BattleResult;


//buff or debuff
typedef enum{
//==================================
//      バフ
//-----------------
//      デバフ
//================================


//======基礎ステータス======
//割合
    //--- BUFF ---
    BUFF_HP_UP,
    BUFF_ATK_UP,
    BUFF_DEF_UP,
    BUFF_SPD_UP,

    //--- DEBUFF ---
    DEBUFF_HP_DOWN,
    DEBUFF_ATK_DOWN,
    DEBUFF_DEF_DOWN,
    DEBUFF_SPD_DOWN,
//実数値
    //--- BUFF ---
    BUFF_HP_VALUE_UP,
    BUFF_ATK_VALUE_UP,
    BUFF_DEF_VALUE_UP,
    BUFF_SPD_VALUE_UP,

    //--- DEBUFF ---
    DEBUFF_HP_VALUE_DOWN,
    DEBUFF_ATK_VALUE_DOWN,
    DEBUFF_DEF_VALUE_DOWN,
    DEBUFF_SPD_VALUE_DOWN,
    
//==================

//=======会心============
    //--- BUFF ---
    BUFF_CRIT_RATE_UP,
    BUFF_CRIT_DMG_UP,

    //--- DEBUFF ---
    DEBUFF_CRIT_RATE_DOWN,
    DEBUFF_CRIT_DMG_DOWN,
//======================

//======効果命中・抵抗======
    //--- BUFF ---
    BUFF_EFFECT_HIT_UP,
    BUFF_EFFECT_RES_UP,

    //--- DEBUFF ---
    DEBUFF_EFFECT_HIT_DOWN,
    DEBUFF_EFFECT_RES_DOWN,
//==========================

//=====治癒量=====
    //--- BUFF ---
    BUFF_HEALING_RATE_UP,

    //--- DEBUFF ---
    DEBUFF_HEALING_RATE_DOWN,
    BUFF_INCOMING_HEALING_UP,
    DEBUFF_INCOMING_HEALING_DOWN,
//==================

//=====シールド強化=====
    //--- BUFF ---
    BUFF_SHIELD_BOOST_UP,

    //--- DEBUFF ---
    DEBUFF_SHIELD_BOOST_DOWN,
//==================

//=====EP回復効率=====
    //--- BUFF ---
    BUFF_ENERGY_REGENE_UP,

    //--- DEBUFF ---
    DEBUFF_ENERGY_REGENE_DOWN,
//==================

//=====撃破特効=====
    //--- BUFF ---
    BUFF_BREAK_EFFECT_UP,

    //--- DEBUFF ---
    DEBUFF_BREAK_EFFECT_DOWN,
//==================

//=====属性与ダメージ=====
    //--- BUFF ---
    BUFF_PHYSICAL_DMG_UP,
    BUFF_FIRE_DMG_UP,
    BUFF_ICE_DMG_UP,
    BUFF_LIGHTNING_DMG_UP,
    BUFF_WIND_DMG_UP,
    BUFF_QUANTUM_DMG_UP,
    BUFF_IMAGINARY_DMG_UP,
    BUFF_ALL_ELEMENT_DMG_UP,

    //--- DEBUFF ---
    DEBUFF_PHYSICAL_DMG_DOWN,
    DEBUFF_FIRE_DMG_DOWN,
    DEBUFF_ICE_DMG_DOWN,
    DEBUFF_LIGHTNING_DMG_DOWN,
    DEBUFF_WIND_DMG_DOWN,
    DEBUFF_QUANTUM_DMG_DOWN,
    DEBUFF_IMAGINARY_DMG_DOWN,
    DEBUFF_ALL_ELEMENT_DMG_DOWN,
//=========================

//=====その他の与ダメージ=====
    //--- BUFF ---
    BUFF_BASIC_DMG_UP,    
    BUFF_SKILL_DMG_UP,    
    BUFF_ULT_DMG_UP,
    BUFF_FOLLOW_DMG_UP,
    BUFF_DOT_DMG_UP,
    BUFF_ADDITIONAL_DMG_UP,
    BUFF_ALL_DMG_UP,

    //--- DEBUFF ---
    DEBUFF_BASIC_DMG_DOWN,    
    DEBUFF_SKILL_DMG_DOWN,    
    DEBUFF_ULT_DMG_DOWN,
    DEBUFF_FOLLOW_DMG_DOWN,
    DEBUFF_DOT_DMG_DOWN,
    DEBUFF_ADDITIONAL_DMG_DOWN,
    DEBUFF_ALL_DMG_DOWN,
//=========================

//=====防御関連=====
    //--- BUFF (防御無視: 攻撃側の能力) ---
    BUFF_DEF_IGNORE_UP,
//==================

//=====属性耐性貫通=====
    //--- BUFF  ---
    BUFF_PHYSICAL_RES,
    BUFF_FIRE_RES,
    BUFF_ICE_RES,
    BUFF_LIGHTNING_RES,
    BUFF_WIND_RES,
    BUFF_QUANTUM_RES,
    BUFF_IMAGINARY_RES,

    //--- DEBUFF ---
    DEBUFF_PHYSICAL_RES_DOWN,
    DEBUFF_FIRE_RES_DOWN,
    DEBUFF_ICE_RES_DOWN,
    DEBUFF_LIGHTNING_RES_DOWN,
    DEBUFF_WIND_RES_DOWN,
    DEBUFF_QUANTUM_RES_DOWN,
    DEBUFF_IMAGINARY_RES_DOWN,
//================================

//=====属性耐性=====
    //--- BUFF ---
    BUFF_PHYSICAL_RES_PEN_UP,
    BUFF_FIRE_RES_PEN_UP,
    BUFF_ICE_RES_PEN_UP,
    BUFF_LIGHTNING_RES_PEN_UP,
    BUFF_WIND_RES_PEN_UP,
    BUFF_QUANTUM_RES_PEN_UP,
    BUFF_IMAGINARY_RES_PEN_UP,
    BUFF_ALL_ELEMENT_RES_UP,

    //--- DEBUFF ---
    DEBUFF_PHYSICAL_RES_PEN_DOWN,
    DEBUFF_FIRE_RES_PEN_DOWN,
    DEBUFF_ICE_RES_PEN_DOWN,
    DEBUFF_LIGHTNING_RES_PEN_DOWN,
    DEBUFF_WIND_RES_PEN_DOWN,
    DEBUFF_QUANTUM_RES_PEN_DOWN,
    DEBUFF_IMAGINARY_RES_PEN_DOWN,
    DEBUFF_ALL_ELEMENT_RES_DOWN,
//================================

//=====属性被ダメージ=====
    //--- BUFF ---
    BUFF_PHYSICAL_DMG_TAKEN_UP,
    BUFF_FIRE_DMG_TAKEN_UP,
    BUFF_ICE_DMG_TAKEN_UP,
    BUFF_LIGHTNING_DMG_TAKEN_UP,
    BUFF_WIND_DMG_TAKEN_UP,
    BUFF_QUANTUM_DMG_TAKEN_UP,
    BUFF_IMAGINARY_DMG_TAKEN_UP,

    //--- DEBUFF ---
    DEBUFF_PHYSICAL_DMG_TAKEN_DOWN,
    DEBUFF_FIRE_DMG_TAKEN_DOWN,
    DEBUFF_ICE_DMG_TAKEN_DOWN,
    DEBUFF_LIGHTNING_DMG_TAKEN_DOWN,
    DEBUFF_WIND_DMG_TAKEN_DOWN,
    DEBUFF_QUANTUM_DMG_TAKEN_DOWN,
    DEBUFF_IMAGINARY_DMG_TAKEN_DOWN,

//=====その他の被ダメージ=====
    //--- BUFF ---
    BUFF_BASIC_DMG_TAKEN_UP,
    BUFF_SKILL_DMG_TAKEN_UP,
    BUFF_ULT_DMG_TAKEN_UP,
    BUFF_FOLLOW_DMG_TAKEN_UP,
    BUFF_DOT_DMG_TAKEN_UP,
    BUFF_ADDITIONAL_DMG_TAKEN_UP,
    BUFF_ALL_DMG_TAKEN_UP,

    //--- DEBUFF ---
    DEBUFF_BASIC_DMG_TAKEN_DOWN,
    DEBUFF_SKILL_DMG_TAKEN_DOWN,
    DEBUFF_ULT_DMG_TAKEN_DOWN,
    DEBUFF_FOLLOW_DMG_TAKEN_DOWN,
    DEBUFF_DOT_DMG_TAKEN_DOWN,
    DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN,
    DEBUFF_ALL_DMG_TAKEN_DOWN,
//===デバフ付与耐性===
    //--- BUFF ---
    BUFF_BLEED_RES,
    BUFF_BURN_RES,
    BUFF_FROZEN_RES,
    BUFF_SHOCK_RES,
    BUFF_WIND_SHEER_RES,
    BUFF_ENTANGLEMENT_RES,
    BUFF_IMPRISONMENT_RES,
    BUFF_CONTROL_EFFECTS_RES,

    //--- DEBUFF ---
    DEBUFF_BLEED_RES,
    DEBUFF_BURN_RES,
    DEBUFF_FROZEN_RES,
    DEBUFF_SHOCK_RES,
    DEBUFF_WIND_SHEER_RES,
    DEBUFF_ENTANGLEMENT_RES,
    DEBUFF_IMPRISONMENT_RES,
    DEBUFF_CONTROL_EFFECTS_RES,
//====ダメージ減少====
    //--- BUFF ---
    BUFF_DMG_MIGRATION_UP,

//===アグロ・ヘイト===
    //--- BUFF ---
    BUFF_AGGRO_UP,
    //--- DEBUFF ---
    DEBUFF_AGGRO_DOWN,

//==== 状態異常 ====
    DEBUFF_BLEED,
    DEBUFF_BURN,
    DEBUFF_FROZEN,
    DEBUFF_SHOCK,
    DEBUFF_WINDSHEAR,
    DEBUFF_ENTANGLEMENT,
    DEBUFF_IMPRISMONMENT,
    
    BUFF_DEBUFF_MAX    
}BuffType;


//buff or debuff duration type
typedef enum {
    DURATION_TYPE_TURN,       // 通常のターン数カウント
    DURATION_TYPE_FOREVER,    //ターンを減らさない
    DURATION_TYPE_OWN_TURN,   // 自身のターン終了時に消える
    DURATION_TYPE_SUSTAIN
} DurationType;


typedef enum {
    Basic,
    Basic_Adjacent,
    EnhancedBasic,
    EnhancedBasic_Adjacent,
    Skill,
    Skill_Adjacent,
    EnhancedSkill,
    EnhancedSkill_Adjacent,
    Ultimate,
    Ultimate_Adjacent,  
    EnhancedUltimate,
    EnhancedUltimate_Adjacent,
    FollowUp,
    FollowUp_Adjacent,
    EnhancedFollowUp,
    EnhancedFollowUp_Adjacent,
    Additional1,
    Additional2,
    Additional3,
    EnhancedAdditional1,
    EnhancedAdditional2,
    EnhancedAdditional3
} AttackType;

typedef enum {
    Basic_Heal,
    Skill_Heal,
    Skill_Adjacent_Heal,
    EnhancedSkill_Heal,
    EnhancedSkill_Adjacent_Heal,
    Ultimate_Heal,
    Ultimate_Adjacent_Heal,  
    EnhancedUltimate_Heal,
    EnhancedUltimate_Adjacent_Heal,
    Gift1_Heal,
    Gift1_Adjacent_Heal,
    Gift2_Heal,
    Gift2_Adjacent_Heal,
} HealType;

typedef enum{
    ActType_1,
    ActType_2,
    ActType_3,
    ActType_4
}ActType;

typedef enum {
    CHARACTER_ID_TRAILBLAZER = 10,
    CHARACTER_ID_HIMEKO = 11,
    CHARACTER_ID_WELT = 12,
    CHARACTER_ID_MARCH_7TH = 13,
    CHARACTER_ID_DAN_HENG = 14,
    CHARACTER_ID_ARLAN = 15,
    CHARACTER_ID_ASTA = 16,
    CHARACTER_ID_HERTA = 17,
    CHARACTER_ID_BRONYA = 18,
    CHARACTER_ID_SEELE = 19,
    CHARACTER_ID_TINGYUN = 110,
    CHARACTER_ID_PELA = 111,
    CHARACTER_ID_SAMPO = 112,
    CHARACTER_ID_JING_YUAN = 113,
    CHARACTER_ID_SUSHANG = 114,
    CHARACTER_ID_BAILU = 115,
    CHARACTER_ID_YANQING = 116,
    CHARACTER_ID_LUOCHA = 118,
    CHARACTER_ID_YUKONG = 119,
    CHARACTER_ID_BLADE = 120,
    CHARACTER_ID_KAFKA = 121,
    CHARACTER_ID_LUKA = 122,
    CHARACTER_ID_DAN_HENG_IMBIBITOR_LUNAE = 123,
    CHARACTER_ID_FU_XUAN = 124,
    CHARACTER_ID_LYNX = 125,
    CHARACTER_ID_JINGLIU = 126,
    CHARACTER_ID_TOPAZ_NUMBY = 127,
    CHARACTER_ID_GUINAIFEN = 128,
    CHARACTER_ID_HUOHUO = 129,
    CHARACTER_ID_ARGENTI = 130,
    CHARACTER_ID_HANYA = 131,
    CHARACTER_ID_RUAN_MEI = 132,
    CHARACTER_ID_DR_RATIO = 133,
    CHARACTER_ID_XUEYI = 134,
    CHARACTER_ID_BLACK_SWAN = 135,
    CHARACTER_ID_MISHA = 136,
    CHARACTER_ID_SPARKLE = 137,
    CHARACTER_ID_ACHERON = 138,
    CHARACTER_ID_GALLAGHER = 139,
    CHARACTER_ID_AVENTURINE = 140,
    CHARACTER_ID_ROBIN = 141,
    CHARACTER_ID_BOOTHILL = 142,
    CHARACTER_ID_FIREFLY = 143,
    CHARACTER_ID_JADE = 144,
    CHARACTER_ID_YUNLI = 145,
    CHARACTER_ID_JIAOQIU = 146,
    CHARACTER_ID_FEIXIAO = 147,
    CHARACTER_ID_LINGSHA = 148,
    CHARACTER_ID_CLARA = 149,
    CHARACTER_ID_SILVER_WOLF = 150,
    CHARACTER_ID_UNKNOWN = -1,
    ENEMY_ID_AUTOMATON_BEETLE = 20,
    ENEMY_ID_AUTOMATON_HOUND = 21,
    ENEMY_ID_AUTOMATON_SPIDER = 22,
    ENEMY_ID_SILVERMANE_CANNONEER = 23,
    ENEMY_ID_SILVERMANE_GUNNER = 24,
    ENEMY_ID_SILVERMANE_SOLDIER = 25,
    ENEMY_ID_FURIAE_ARCHER = 26,
    ENEMY_ID_TEST = 2100,
} CharacterID;

typedef enum {
//Abundance　豊穣光円錐
//星3
    lightcone_ID_Cornucopia = 100,
    lightcone_ID_Fine_Fruit = 101,
    lightcone_ID_Multiplication = 102,
//星4
    lightcone_ID_Post_Op_Conversation = 103,
    lightcone_ID_Shared_Feeling = 104,
    lightcone_ID_Perfect_Timing = 105,
    lightcone_ID_Quid_Pro_Quo = 106,
    lightcone_ID_What_Is_Real = 107,
    lightcone_ID_Dreams_Montage = 108,
    lightcone_ID_Hey_Over_Here = 109,
    lightcone_ID_Warmth_Shortens_Cold_Nights = 110,
    lightcone_ID_Unto_Tomorrows_Morrow = 111,
//星5 餅の場合は記述する
    lightcone_ID_Echoes_Of_The_Coffin = 112,//金髪の男　餅
    lightcone_ID_Time_Waits_For_No_One = 113,//白露　餅
    lightcone_ID_Night_Of_Fright = 114,//フォフォ　餅
    lightcone_ID_Scent_Alone_Stays_True = 115,//霊砂　餅
//Destruction 壊滅光円錐
//星3
    lightcone_ID_Collapsing_Sky = 116,
    lightcone_ID_Shattered_Home = 117,
    lightcone_ID_Mutual_Demise = 118,
//星4
    lightcone_ID_The_Moles_Welcome = 119,
    lightcone_ID_A_Secret_Vow = 120,
    lightcone_ID_Under_The_Blue_Sky = 121,
    lightcone_ID_Woof_Walk_Time = 122,
    lightcone_ID_Flames_Afar = 123,
    lightcone_ID_Indelible_Promise = 124,
    lightcone_ID_Ninja_Record_Sound_Hunt = 125,
    lightcone_ID_Nowhere_To_Run = 126,
    lightcone_ID_A_Trail_Of_Bygone_Blood = 127,
//星5
    lightcone_ID_Something_Irreplaceable = 128,//クラーラ餅
    lightcone_ID_The_Unreachable_Side = 129,//刀餅
    lightcone_ID_I_Shall_Be_My_Own_Sword = 130,//鏡げん餅
    lightcone_ID_Brighter_Than_The_Sun = 131,//たんこう餅
    lightcone_ID_Whereabouts_Should_Dreams_Rest = 132,//ホタル餅
    lightcone_ID_Dance_at_Sunset = 133,//雲離餅
    lightcone_ID_Flames_Of_Blood_Blaze_My_Path = 134,//モーディス餅
    lightcone_ID_Thus_Burns_The_Dawn = 135,//カスライナ餅
//Erudition 知恵光円錐
//星3
    lightcone_ID_Sagacity = 136,
    lightcone_ID_Data_Bank = 137,
    lightcone_ID_Passkey = 138,
//星4
    lightcone_ID_A_Dream_Scented_In_Wheat = 139,
    lightcone_ID_The_Birth_Of_The_Self = 140,
    lightcone_ID_Make_The_World_Clamor = 141,
    lightcone_ID_Geniuses_Repose = 142,
    lightcone_ID_The_Seriousness_Of_Breakfast = 143,
    lightcone_ID_Today_Is_Another_Peaceful_Day = 144,
    lightcone_ID_The_Day_The_Cosmos_Fell = 145,
    lightcone_ID_After_The_Charmony_Fall = 146,
    lightcone_ID_The_Great_Cosmic_Enterprise = 147,
//星5
    lightcone_ID_Night_On_The_Milky_Way = 148,//姫子 餅
    lightcone_ID_Before_Dawn = 149,//けいげん 餅
    lightcone_ID_An_Instant_Before_A_Gaze = 150,//アルジェンティ 餅
    lightcone_ID_Yet_Hope_Is_Priceless = 151,//蛇のやつ 餅
    lightcone_ID_Ninjutsu_Inscription_Dazzling_Evilbreaker = 152,//忍者 餅
    lightcone_ID_Into_The_Unreachable_Veil = 153,//ｍヘルタ 餅
    lightcone_ID_Life_Should_Be_Cast_To_Flames = 154,//アナイクス 餅
    lightcone_ID_Eternal_Calculus = 155,//ヘルタ交換 
//Harmony 調和光円錐
//星3
    lightcone_ID_Chorus = 156,
    lightcone_ID_Meshing_Cogs = 157,
    lightcone_ID_Mediation = 158,
//星4
    lightcone_ID_Memories_Of_The_Past = 159,
    lightcone_ID_Planetary_Rendezvous = 160,
    lightcone_ID_Dance_Dance_Dance = 161,
    lightcone_ID_Past_And_Future = 162,
    lightcone_ID_Dreamville_Adventure = 163,
    lightcone_ID_Poised_To_Bloom = 164,
    lightcone_ID_For_Tomorrows_Journey = 165,
    lightcone_ID_The_Forever_Victual = 166,
    lightcone_ID_Carve_The_Moon_Weave_The_Clouds = 167,
    lightcone_ID_In_Pursuit_Of_The_Wind = 168,
//星5
    lightcone_ID_A_Grounded_Ascent = 169,//サンデー餅
    lightcone_ID_But_The_Battle_Isnt_Over = 170,//ブローニャ餅
    lightcone_ID_Past_Self_In_Mirror = 171,//ルアン餅
    lightcone_ID_Earthly_Escapade = 172,//花火餅
    lightcone_ID_Flowing_Nightglow = 173,//ロビン餅
    lightcone_ID_If_Time_Were_A_Flower = 174,//トリビー
    lightcone_ID_Epoch_Etched_In_Golden_Blood = 175,//フリーな
//Hunt 巡狩光円錐
//星3
    lightcone_ID_Arrows = 176,
    lightcone_ID_Darting_Arrow = 177,
    lightcone_ID_Adversarial = 178,
//星4
    lightcone_ID_Swordplay = 179,
    lightcone_ID_Subscribe_For_More = 180,
    lightcone_ID_River_Flows_In_Spring = 181,
    lightcone_ID_Shadowed_By_Night = 182,
    lightcone_ID_Only_Silence_Remains = 183,
    lightcone_ID_Return_To_Darkness = 184,
    lightcone_ID_Final_Victor = 185,
    lightcone_ID_See_You_At_The_End = 186,
//星5
    lightcone_ID_Sleep_Like_The_Dead = 187,//彦卿餅
    lightcone_ID_The_Hell_Where_Ideals_Burn = 188,//アーチャーの餅
    lightcone_ID_Cruising_In_The_Stellar_Sea = 189,//ヘルタ交換
    lightcone_ID_In_The_Night = 190,//ゼーレ餅
    lightcone_ID_Worrisome_Blissful = 191,//トパーズ餅
    lightcone_ID_Baptism_Of_Pure_Thought = 192,//Dr.レイシオ餅
    lightcone_ID_Sailing_Towards_A_Second_Life = 193,//ブートヒル餅
    lightcone_ID_I_Venture_Forth_To_Hunt = 194,//飛霄餅
    lightcone_ID_The_Finale_Of_A_Lie = 195,//黒い影の餅
//Nihility 虚無光円錐
//星3
    lightcone_ID_Void = 196,
    lightcone_ID_Loop = 197,
    lightcone_ID_Hidden_Shadow = 198,
//星4
    lightcone_ID_Good_Night_And_Sleep_Well = 199,
    lightcone_ID_Eyes_Of_The_Prey = 200,
    lightcone_ID_Resolution_Shines_As_Pearls_Of_Sweat = 201,
    lightcone_ID_Fermata = 202,
    lightcone_ID_Boundless_Choreo = 203,
    lightcone_ID_Before_The_Tutorial_Mission_Starts = 204,
    lightcone_ID_We_Will_Meet_Again = 205,
    lightcone_ID_Its_Showtime = 206,
    lightcone_ID_Holiday_Thermae_Escapade = 207,
//星5
    lightcone_ID_In_The_Name_Of_The_World = 208,//ヴェルト餅
    lightcone_ID_Patience_Is_All_You_Need = 209,//カフカ餅
    lightcone_ID_Incessant_Rain = 210,
    lightcone_ID_Reforged_Remembrance = 211,//ブラックスワン餅
    lightcone_ID_Along_The_Passing_Shore = 212,//黄泉餅
    lightcone_ID_Those_Many_Springs = 213,//椒丘餅
    lightcone_ID_Long_Road_Leads_Home = 214,//新ていうんの餅
    lightcone_ID_Lies_Dance_On_The_Breeze = 215,//ねこの餅
    lightcone_ID_Why_Does_The_Ocean_Sing = 216,//くじらの餅
    lightcone_ID_Never_Forget_Her_Flame = 217,//げきはお姉の餅
    lightcone_ID_Reforged_In_Hellfire = 218,//せんや刀の餅
    lightcone_ID_Solitary_Healing = 219,//ヘルタ交換
//Preservation 存護光円錐
//星3
    lightcone_ID_Amber = 220,
    lightcone_ID_Defense = 221,
    lightcone_ID_Pioneering = 222,
//星4
    lightcone_ID_Day_One_Of_My_New_Life = 223,
    lightcone_ID_Landau_s_Choice = 224,
    lightcone_ID_Trend_Of_The_Universal_Market = 225,
    lightcone_ID_We_Are_Wildfire = 226,
    lightcone_ID_Destiny_s_Threads_Forewoven = 227,
    lightcone_ID_Concert_For_Two = 228,
    lightcone_ID_This_Is_Me = 229,
    lightcone_ID_Journey_Forever_Peaceful = 230,
//星5
    lightcone_ID_Moment_Of_Victory = 231,//ジェパード餅
    lightcone_ID_She_Already_Shut_Her_Eyes = 232,//符玄餅
    lightcone_ID_Inherently_Unjust_Destiny = 233,//アベンチュリン餅
    lightcone_ID_Though_Worlds_Apart = 234,//たんこう(存護)の餅
    lightcone_ID_Texture_Of_Memories = 235,//ヘルタ交換
//Remembrance 記憶光円錐
//星3
    lightcone_ID_Shadowburn = 236,
    lightcone_ID_Reminiscence = 237,
//星4
    lightcone_ID_Victory_In_A_Blink = 238,
    lightcone_ID_Geniuses_Greetings = 239,
    lightcone_ID_The_Story_s_Next_Page = 240,
    lightcone_ID_Fly_Into_A_Pink_Tomorrow = 241,
    lightcone_ID_Sweat_Now_Cry_Less = 242,
    lightcone_ID_The_Flower_Remembers = 243,
//星5
    lightcone_ID_Long_May_Rainbows_Adorn_The_Sky = 244, //ヒアンーの餅
    lightcone_ID_Memory_s_Curtain_Never_Falls = 245,//ヘルタ交換
    lightcone_ID_Time_Woven_Into_Gold = 246,//アグライアの餅
    lightcone_ID_Make_Farewells_More_Beautiful = 247,//キャストリスの餅
    lightcone_ID_To_Evernight_s_Stars = 248,//闇なのかの餅
    lightcone_ID_This_Love_Forever = 249,//     
    // 光円錐固有ID（キャラIDと被らない大きい値にする）
}lightconeID;



inline float levelStatusTable(const int attackerLevel){
// 崩壊スターレイル キャラLv毎の固有値テーブル (Lv.1 〜 Lv.80)
// 配列の添字(インデックス)がそのままキャラクターのレベルに対応します
    const float LEVEL_STATUS_VALUES[MAX_CHARACTER_LEVEL] = {
        54.0000,   // Lv.1
        58.0000,   // Lv.2
        62.0000,   // Lv.3
        67.5264,   // Lv.4
        70.5094,   // Lv.5
        73.5228,   // Lv.6
        76.5660,   // Lv.7
        79.6385,   // Lv.8
        82.7395,   // Lv.9
        85.8684,   // Lv.10
        91.4944,   // Lv.11
        97.0680,   // Lv.12
        102.5892,  // Lv.13
        108.0579,  // Lv.14
        113.4743,  // Lv.15
        118.8383,  // Lv.16
        124.1499,  // Lv.17
        129.4091,  // Lv.18
        134.6159,  // Lv.19
        139.7703,  // Lv.20
        149.3323,  // Lv.21
        158.8011,  // Lv.22
        168.1768,  // Lv.23
        177.4594,  // Lv.24
        186.6489,  // Lv.25
        195.7452,  // Lv.26
        204.7484,  // Lv.27
        213.6585,  // Lv.28
        222.4754,  // Lv.29
        231.1199,  // Lv.30
        246.4276,  // Lv.31
        261.1810,  // Lv.32
        275.4733,  // Lv.33
        289.3179,  // Lv.34
        302.7275,  // Lv.35
        315.7144,  // Lv.36
        328.2905,  // Lv.37
        340.4671,  // Lv.38
        352.2554,  // Lv.39
        363.6658,  // Lv.40
        408.1240,  // Lv.41
        451.7883,  // Lv.42
        494.6798,  // Lv.43
        536.8188,  // Lv.44
        578.2249,  // Lv.45
        618.9172,  // Lv.46
        658.9138,  // Lv.47
        698.2325,  // Lv.48
        736.8905,  // Lv.49
        774.9041,  // Lv.50
        871.0599,  // Lv.51
        964.8705,  // Lv.52
        1056.4206, // Lv.53
        1145.7910, // Lv.54
        1233.0585, // Lv.55
        1318.2965, // Lv.56
        1401.5750, // Lv.57
        1482.9608, // Lv.58
        1562.5178, // Lv.59
        1640.3068, // Lv.60
        1752.3215, // Lv.61
        1861.9011, // Lv.62
        1969.1242, // Lv.63
        2074.0659, // Lv.64
        2176.7983, // Lv.65
        2277.3904, // Lv.66
        2375.9085, // Lv.67
        2472.4160, // Lv.68
        2566.9739, // Lv.69
        2659.6406, // Lv.70
        2780.3044, // Lv.71
        2898.6022, // Lv.72
        3014.6029, // Lv.73
        3128.3729, // Lv.74
        3239.9758, // Lv.75
        3349.4730, // Lv.76
        3456.9236, // Lv.77
        3562.3843, // Lv.78
        3665.9099, // Lv.79
        3767.5533  // Lv.80
    };

    return LEVEL_STATUS_VALUES[attackerLevel - 1];
}
