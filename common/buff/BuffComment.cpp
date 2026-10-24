#include <sstream>

#include "BuffComment.h"
#include "BuffId.h"


std::string commentedBuff(BuffEntry& buff, BattleContext& ctx){
    std::ostringstream oss;
    switch (buff.buffId)
    {//キャラクターのバフ・デバフ
        //クラーラ
    case BUFFID_CLARA_DMG_MIGRATION_ULT:
        oss << "命令じゃなくて約束: 受けるダメージが" << buff.value * 100 << "%ダウン。残り" << buff.duration << "ターン";
        break;
    case BUFFID_CLARA_AGGRO_UP_ULT:
        oss << "命令じゃなくて約束: アグロ +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_CLARA_DMG_MIGRATION_TALENT:
        oss << "庇護: 受けるダメージ-" << buff.value * 100 << "%。";
        break;
    case BUFFID_CLARA_COUNTER_STACK:
        oss << "強化反撃: 自身以外の味方が攻撃を受けてもカウンターを行い、カウンターのダメージ倍率がアップする。残り" << buff.stack << "回。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_CLARA_ADDITIONAL3:
        oss << "追加能力3: 反撃のダメージ倍率 +" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_CLARA_COUNTER_MARK:
        oss << "クラーラのカウンターマーク" ;
        break;
        //姫子
    case DEBUFFID_HIMEKO_ADDITIONAL1:
        oss << "燃焼 (姫子の攻撃力%)" << buff.value * 100 << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_HIMEKO_ADDITIONAL3:
        oss << "道標: 会心率 + " << buff.value * 100 << "%。";
        break;
    case BUFFID_HIMEKOlightcone_DMG_ALL_UP:
        oss << "BUFFID_HIMEKOlightcone_DMG_ALL_UP  value: " << buff.value * 100 << "duration" << buff.duration;
        break;
        //ゼーレ
    case BUFFID_SEELE_ADDITIONAL1:
        oss << "夜行: 与ダメージ + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_SEELE_ADDITIONAL2:
        oss << "増幅(追加能力2): 量子属性耐性貫通 + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_SEELE_SKILL_SPD_BOOST:
        oss << "加速: 速度 + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_SEELE_GIFT_DMG_ALL_UP:
        oss << "増幅(天賦): 与ダメージ + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_SEELE_ZOUHUKU:
        oss << "増幅状態" << "残り" << buff.duration << "ターン";
        break;
    //ブローニャ
    case BUFFID_BRONYA_ADDITIONAL1:
        oss << "追加能力1: 与ダメージup +" << buff.value * 100 << "%。";
        break;
    case BUFFID_BRONYA_ADDITIONAL3:
        oss << "陣地(追加能力3): 防御力" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BRONYA_SKILL_DMG_ALL_UP:
        oss << "ダメージアップ: 与ダメージ +" << buff.value * 100 << "%。"<<"残り" << buff.duration << "ターン";
        break;
    case BUFFID_BRONYA_ULT_ATTACK_UP:
        oss << "ベロブルグ行進曲: 攻撃力 +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BRONYA_ULT_CRIT_DMG_UP:
        oss << "ベロブルグ行進曲: 会心ダメージ +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    //ヴェルト
    case BUFFID_WELT_ADDITIONAL1:
        oss << "追加能力1: 与ダメージup +" << buff.value * 100 << "%。";
        break;
    case BUFFID_WELT_ADDITIONAL3:
        oss << "追加能力3: " << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_SKILL_SPD_DOWN:
        oss << "スキル速度低下: 速度 -" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_ULT_SPD_DOWN:
        oss << "必殺技速度低下: 速度 -" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_IMPRISONED:
        oss << "幽閉: 行動不能";
        break;
    case DEBUFFID_WELT_ULT_WEIGHTLESS:
        oss << "必殺技無重力: 行動不能";
        break;
    case DEBUFFID_WELT_GIFT_WEIGHTLESS_SPD_DOWN:
        oss << "天賦無重力: 速度 -" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_GIFT_WEIGHTLESS_DEF_DOWN:
        oss << "天賦無重力: 防御力 -" << buff.value * 100 << "%。";
        break;
    //白露
    case BUFFID_BAILU_ULT_BUFF:
        oss << "生生: 攻撃を受けるとHPが回復する。(回復量" << buff.value  << ")。(残り回数" << buff.ableCount << ")。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BAILU_GIFT_HP_UP:
        oss << "岐黄精義: 最大HP +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BAILU_MIGRATION_UP:
        oss << "鱗淵の恩沢: 受けるダメージ -" << buff.value * 100 << "%。" ;
        break;
    //停雲
    case BUFFID_TINGYUN_ADDITIONAL1:
        oss << "留晴(追加能力1): 速度 +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_TINGYUN_ADDITIONAL2:
        oss << "除災(追加能力2): 通常攻撃与ダメージ +" << buff.value * 100 << "%。" ;
        break;
    case BUFFID_TINGYUN_SKILL:
    {
        Status* s = ctx.getCharStatusById(buff.sourceId);
        int atkValue = s->Atk * buff.value;
        oss << "賜福: 攻撃力 +" << atkValue << "。(攻撃％)" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    }  
    case BUFFID_TINGYUN_ULT_DMG_BOOST:
        oss << "慶雲光覆儀祷: 与ダメージ +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    // ジェパード
    case BUFFID_GEPARD_ADDITIONAL3:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_GEPARD_SKILL_FROZEN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    // 彦卿
    case BUFFID_YANQING_SOULSTEEL_SYNC:
        oss << "智剣連心";
        break;
    case BUFFID_YANQING_ULT_CRIT_RATE_UP:
        oss << "快雨かいうに戯たわむれる燕: 会心率+" << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case BUFFID_YANQING_ULT_CRIT_DMG_UP:
        oss << "快雨かいうに戯たわむれる燕: 会心ダメージ+" << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case BUFFID_YANQING_GIFT_CRIT_RATE_UP:
        oss << "智剣連心: 会心率+" << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case BUFFID_YANQING_GIFT_CRIT_DMG_UP:
        oss << "智剣連心: 会心ダメージ+" << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case BUFFID_YANQING_ADDITIONAL2:
        oss << "凌霜: 効果抵抗" << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_YANQING_GIFT_FROZEN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_YANQING_ADDITIONAL3:
        oss << "軽呂: 速度+" << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    // 銀狼
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_NONE:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_RES_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_SKILL_ALL_ELEMENT_RES_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ULT_DEF_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_GIFT_ATK_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_GIFT_DEF_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_GIFT_SPD_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ADDITIONAL3:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    // 銀郎強化版
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_NONE:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_RES_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ALL_ELEMENT_RES_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_ULT_DEF_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_GIFT_ATK_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_GIFT_DEF_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_GIFT_SPD_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    case DEBUFFID_SILVERWOLF_ENHANCED_ADDITIONAL3:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    // カフカ
    case DEBUFFID_KAFKA_ULT_SHOCK:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //敵のバフ・デバフ
    case  DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN:
        oss << "DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN value" << buff.value << "duration " << buff.duration;
        break;
    case BUFFID_SILVERMANECANNONEER_SUPPORT:
        oss << "BUFFID_SILVERMANECANNONEER_SUPPORT";
        break;
    case DEBUFFID_SILVERMANEGUNNER_BLEED:
        oss << "出血: 最大HPの" << buff.value << "%ダメージ" << "残り" <<buff.duration << "ターン"; 
        break;
//光円錐
    case BUFFID_SOMETHINGIRREPLACEABLE_DMG_UP:
        oss << "クラーラ餅: 与ダメージ+" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;

//壊滅
    //Collapsing Sky
    case BUFFID_COLLAPSING_SKY_BASIC_DMG_BOOST:
    case BUFFID_COLLAPSING_SKY_SKILL_DMG_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Mutual Demise
    case BUFFID_MUTUAL_DEMISE_CRIT_RATE_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Shattered Home
    case BUFFID_SHATTERED_HOME_DMG_ALL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //A Secret Vow
    case BUFFID_A_SECRET_VOW_DMG_UP:
    case BUFFID_A_SECRET_VOW_CONDITIONAL_DMG_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //A Trail of Bygone Blood
    case BUFFID_A_TRAIL_OF_BYGONE_BLOOD_CRIT_RATE_UP:
    case BUFFID_A_TRAIL_OF_BYGONE_BLOOD_SKILL_DMG_UP:
    case BUFFID_A_TRAIL_OF_BYGONE_BLOOD_ULT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Flames Afar
    case BUFFID_FLAMES_AFAR_DMG_UP_BY_HP_LOSS:
    case BUFFID_FLAMES_AFAR_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Indelible Promise
    case BUFFID_INDELIBLE_PROMISE_BREAK_EFFECT_UP:
    case BUFFID_INDELIBLE_PROMISE_CRIT_RATE_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Ninja Record: Sound Hunt
    case BUFFID_NINJA_RECORD_SOUND_HUNT_HP_UP:
    case BUFFID_NINJA_RECORD_SOUND_HUNT_CRIT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Nowhere to Run
    case BUFFID_NOWHERE_TO_RUN_ATK_UP:
    case BUFFID_NOWHERE_TO_RUN_HEAL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //The Moles Welcome You
    case BUFFID_THE_MOLES_WELCOME_YOU_ATK_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Under the Blue Sky
    case BUFFID_UNDER_THE_BLUE_SKY_ATK_UP:
    case BUFFID_UNDER_THE_BLUE_SKY_CRIT_RATE_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Woof! Walk Time!
    case BUFFID_WOOF_WALK_TIME_ATK_UP:
    case BUFFID_WOOF_WALK_TIME_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
//知恵
    //Data Bank
    case BUFFID_DATA_BANK_ULT_DMG_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Passkey
    case BUFFID_PASSKEY_EP_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Sagacity
    case BUFFID_SAGACITY_ULT_ATK_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //A Dream Scented in Wheat
    case BUFFID_A_DREAM_SCENTED_IN_WHEAT_CRIT_RATE_UP:
    case BUFFID_A_DREAM_SCENTED_IN_WHEAT_FOLLOW_DMG_UP:
    case BUFFID_A_DREAM_SCENTED_IN_WHEAT_ULT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //After the Charmony Fall
    case BUFFID_AFTER_THE_CHARMONY_FALL_BREAK_EFFECT_UP:
    case BUFFID_AFTER_THE_CHARMONY_FALL_SPD_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Geniuses' Repose
    case BUFFID_GENIUSES_REPOSE_ATK_UP:
    case BUFFID_GENIUSES_REPOSE_CRIT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Make the World Clamor
    case BUFFID_MAKE_THE_WORLD_CLAMOR_ULT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //The Birth of the Self
    case BUFFID_THE_BIRTH_OF_THE_SELF_FOLLOW_DMG_UP:
    case BUFFID_THE_BIRTH_OF_THE_SELF_CONDITIONAL_FOLLOW_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //The Day The Cosmos Fell
    case BUFFID_THE_DAY_THE_COSMOS_FELL_ATK_UP:
    case BUFFID_THE_DAY_THE_COSMOS_FELL_CRIT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //The Great Cosmic Enterprise
    case BUFFID_THE_GREAT_COSMIC_ENTERPRISE_ATK_UP:
    case BUFFID_THE_GREAT_COSMIC_ENTERPRISE_ALL_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //The Seriousness of Breakfast
    case BUFFID_THE_SERIOUSNESS_OF_BREAKFAST_DMG_UP:
    case BUFFID_THE_SERIOUSNESS_OF_BREAKFAST_ATK_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Today Is Another Peaceful Day
    case BUFFID_TODAY_IS_ANOTHER_PEACEFUL_DAY_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
//調和
    //Chorus
    case BUFFID_CHORUS_ATK_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Mediation
    case BUFFID_MEDIATION_SPD_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Carve the Moon, Weave the Clouds
    case BUFFID_CARVE_THE_MOON_ATK_UP:
    case BUFFID_CARVE_THE_MOON_CRIT_DMG_UP:
    case BUFFID_CARVE_THE_MOON_ENERGY_REGEN_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Dreamville Adventure
    case BUFFID_DREAMVILLE_ADVENTURE_BASIC_DMG_UP:
    case BUFFID_DREAMVILLE_ADVENTURE_SKILL_DMG_UP:
    case BUFFID_DREAMVILLE_ADVENTURE_ULT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //For Tomorrow's Journey
    case BUFFID_FOR_TOMORROWS_JOURNEY_ATK_UP:
    case BUFFID_FOR_TOMORROWS_JOURNEY_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //In Pursuit of the Wind
    case BUFFID_IN_PURSUIT_OF_THE_WIND_BREAK_EFFECT_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Memories of the Past
    case BUFFID_MEMORIES_OF_THE_PAST_BREAK_EFFECT_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Past and Future
    case BUFFID_PAST_AND_FUTURE_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Planetary Rendezvous
    case BUFFID_PLANETARY_RENDEZVOUS_DMG_UP:
    case BUFFID_PLANETARY_RENDEZVOUS_DMG_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Poised to Bloom
    case BUFFID_POISED_TO_BLOOM_ATK_UP:
    case BUFFID_POISED_TO_BLOOM_CRIT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //The Forever Victual
    case BUFFID_THE_FOREVER_VICTUAL_ATK_UP:
    case BUFFID_THE_FOREVER_VICTUAL_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
//巡狩
    //Arrows
    case BUFFID_ARROWS_CRIPRATE_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Adversarial
    case BUFFID_ADVERSARIAL_SPD_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Darting Arrow
    case BUFFID_DARTING_ARROW_ATK_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Final Victor
    case BUFFID_FINAL_VICTOR_ATK_UP:
    case BUFFID_FINAL_VICTOR_CRIT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Only Silence Remains
    case BUFFID_ONLY_SILENCE_REMAINS_ATK_UP:
    case BUFFID_ONLY_SILENCE_REMAINS_CRIT_RATE_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Race to the Horizon
    case BUFFID_RACE_TO_THE_HORIZON_ATK_UP:
    case BUFFID_RACE_TO_THE_HORIZON_CRIT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //River Flows in Spring
    case BUFFID_RIVER_FLOWS_IN_SPRING_SPD_UP:
    case BUFFID_RIVER_FLOWS_IN_SPRING_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Return to Darkness
    case BUFFID_RETURN_TO_DARKNESS_CRIT_RATE_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //See You at the End
    case BUFFID_SEE_YOU_AT_THE_END_CRIT_DMG_UP:
    case BUFFID_SEE_YOU_AT_THE_END_SKILL_DMG_UP:
    case BUFFID_SEE_YOU_AT_THE_END_FOLLOW_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Shadowed by Night
    case BUFFID_SHADOWED_BY_NIGHT_BREAK_EFFECT_UP:
    case BUFFID_SHADOWED_BY_NIGHT_SPD_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Subscribe for More
    case BUFFID_SUBSCRIBE_FOR_MORE_BASIC_DMG_UP:
    case BUFFID_SUBSCRIBE_FOR_MORE_SKILL_DMG_UP:
    case BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_BASIC_DMG_UP:
    case BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_SKILL_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Swordplay
    case BUFFID_SWORDPLAY_DMG_UP:
    case BUFFID_SWORDPLAY_DMG_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
//虚無
    //Hidden Shadow
    case BUFFID_HIDDEN_SHADOW_BASIC_ATTACK_ADDITIONAL:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Loop
    case BUFFID_LOOP_DMG_ALL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Void
    case BUFFID_VOID_EFFECT_HIT_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Before the Tutorial Mission Starts
    case BUFFID_BEFORE_THE_TUTORIAL_MISSION_STARTS_EFFECT_HIT_RATE_UP:
    case BUFFID_BEFORE_THE_TUTORIAL_MISSION_STARTS_EP_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Boundless Choreo
    case BUFFID_BOUNDLESS_CHOREO_CRIT_RATE_UP:
    case BUFFID_BOUNDLESS_CHOREO_CRIT_DMG_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Eyes of the Prey
    case BUFFID_EYES_OF_THE_PREY_EFFECT_HIT_UP:
    case BUFFID_EYES_OF_THE_PREY_DOT_DMG_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Fermata
    case BUFFID_FERMATA_BREAK_EFFECT_UP:
    case BUFFID_FERMATA_DMG_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Good Night and Sleep Well
    case BUFFID_GOOD_NIGHT_AND_SLEEP_WELL_DMG_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Holiday Thermae Escapade
    case BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_UP:
    case BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_TAKEN_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //It's Showtime
    case BUFFID_ITS_SHOWTIME_ATK_UP:
    case BUFFID_ITS_SHOWTIME_DMG_ALL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Resolution Shines As Pearls of Sweat
    case BUFFID_RESOLUTION_SHINES_AS_PEARLS_OF_SWEAT_DEF_DOWN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //We Will Meet Again
    case BUFFID_WE_WILL_MEET_AGAIN_ADDITIONAL_DMG_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
//存護
    //Amber
    case BUFFID_AMBER_DEF_UP:
    case BUFFID_AMBER_LOW_HP_DEF_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Defense
    case BUFFID_DEFENSE_HP_HEAL:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Pioneering
    case BUFFID_PIONEERING_HP_HEAL:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Concert for Two
    case BUFFID_CONCERT_FOR_TWO_DEF_UP:
    case BUFFID_CONCERT_FOR_TWO_DMG_ALL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Day One of My New Life
    case BUFFID_DAY_ONE_OF_MY_NEW_LIFE_DEF_UP:
    case BUFFID_DAY_ONE_OF_MY_NEW_LIFE_ELEMENT_RES_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Destiny's Threads Forewoven
    case BUFFID_DESTINYS_THREADS_FOREWOVEN_EFFECT_RES_UP:
    case BUFFID_DESTINYS_THREADS_FOREWOVEN_DMG_ALL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Journey, Forever Peaceful
    case BUFFID_JOURNEY_FOREVER_PEACEFUL_SHIELD_UP:
    case BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Landau's Choice
    case BUFFID_LANDAUS_CHOICE_MIGRATION_UP:
    case BUFFID_LANDAUS_CHOICE_AGGRO_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //This Is Me
    case BUFFID_THIS_IS_ME_DEF_UP:
    case BUFFID_THIS_IS_ME_BASE_DMG_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Trend of the Universal Market
    case BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_DEF_UP:
    case BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN:
    case BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //We Are Wildfire
    case BUFFID_WE_ARE_WILDFIRE_MIGRATION_UP:
    case BUFFID_WE_ARE_WILDFIRE_HEAL_UP_EXPLAIN:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
//豊穣
    //Cornucopia
    case BUFFID_CORNOCOPIA_HEALING_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Dreams Montage
    case BUFFID_DREAMS_MONTAGE_SPD_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Hey, Over Here
    case BUFFID_HEY_OVER_HERE_HP_RATE_UP:
    case BUFFID_HEY_OVER_HERE_HEALING_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Perfect Timing
    case BUFFID_PERFECT_TIMING_EFFECT_RES_UP:
    case BUFFID_PERFECT_TIMING_HEALING_BOOST_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Post-Op Conversation
    case BUFFID_POST_OP_CONVERSATION_ENERGY_REGEN_UP:
    case BUFFID_POST_OP_CONVERSATION_HEALING_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Quid Pro Quo
    case BUFFID_QUID_PRO_QUO_ENERGY_REGEN_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Shared Feeling
    case BUFFID_SHARED_FEELING_HEALING_RATE_UP:
    case BUFFID_SHARED_FEELING_EP_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Unto Tomorrow's Morrow
    case BUFFID_UNTO_TOMORROWS_MORROW_HEALING_RATE_UP:
    case BUFFID_UNTO_TOMORROWS_MORROW_DMG_ALL_UP:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //Warmth Shortens Cold Nights
    case BUFFID_WARMTH_SHORTENS_COLD_NIGHTS_HP_UP:
    case BUFFID_WARMTH_SHORTENS_COLD_NIGHTS_HEALING_BOOST:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    //What Is Real?
    case BUFFID_WHAT_IS_REAL_BREAK_EFFECT_UP:
    case BUFFID_WHAT_IS_REAL_HEAL:
        oss << "コメント: " << buff.value * 100 << "%。" << buff.duration << "ターン。";
        break;
    default:
        break;
    }

    return oss.str();
}
